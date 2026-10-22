#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) lbl_80404F64;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);

}

// Script (object, value): object float +0x89c.
extern "C" void fn_80027C40(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    F(float, o, 0x89c) = fn_802AB6B8(a, b);
}
