#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* lbl_80404F64;              // game globals
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);   // script object argument
void fn_801187FC(void*, unsigned short, int, int, int, int);
}

// Script (object, id): fn_801187FC(object, id, 0, 0, 0, 1).
extern "C" void fn_80019B90(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    fn_801187FC(o, fn_802AB650(a, b), 0, 0, 0, 1);
}
