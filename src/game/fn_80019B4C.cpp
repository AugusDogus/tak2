#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;              // game globals
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);   // script object argument
void fn_8011B2A8(void*, float);
}

struct Clip { S32 a, b; F32 len; };

// Script (object): fn_8011B2A8(component, length of its current clip).
extern "C" void fn_80019B4C(char* a, void* b) {
    char* c = F(char*, fn_801D5FBC(a, b, 0), 0x5bf8);
    fn_8011B2A8(c, F(Clip*, c, 0x1a8)[F(int, c, 0x1c8)].len);
}
