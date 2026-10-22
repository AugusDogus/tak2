#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
char* fn_801D5FBC(void*, void*, int);   // script object argument
void fn_800862D4(void*, int);
}

// Script (object, id): fn_800862D4(object +0x5c4c, id).
extern "C" void fn_80018D18(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    int id = fn_802AB650(a, b);
    fn_800862D4(o + 0x5c4c, id);
}
