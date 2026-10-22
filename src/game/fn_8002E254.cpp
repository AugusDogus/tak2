#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* lbl_80404F64;
extern char* lbl_80404EDC;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);

void fn_80206BE4(char*, int, float, float);
}

// Script (object, a, b, on): fn_80206BE4(object, on != 0, a, b).
extern "C" void fn_8002E254(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    float x = fn_802AB6B8(a, b);
    float y = fn_802AB6B8(a, b);
    int on = fn_802AB650(a, b) != 0;
    fn_80206BE4(o, on, x, y);
}
