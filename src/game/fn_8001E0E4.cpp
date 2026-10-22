#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* lbl_80404F64;
extern char* lbl_80404EDC;
extern char* lbl_80404E04;   // meters HUD
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);

}

// Script (object, other): object field 0x544 = other's field 0x80 (model).
extern "C" void fn_8001E0E4(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    F(int, o, 0x544) = F(int, fn_801D5FBC(a, b, 0), 0x80);
}
