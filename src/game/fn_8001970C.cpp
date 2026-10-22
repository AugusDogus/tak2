#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);   // script object argument
extern float lbl_803467AC[];
void fn_8011B9B8(void*, int, int, float);
}

// Script (object, v): fn_8011B9B8(object +0x5bf8, v, 0, 1.0).
extern "C" void fn_8001970C(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    int v = fn_802AB650(a, b);
    fn_8011B9B8(F(void*, o, 0x5bf8), v, 0, lbl_803467AC[0]);
}
