#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* lbl_80404F64;              // game globals (+0x3dc players, +0x3e4 count)
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);   // script object argument
void fn_8011BDD8(void*, int);
}

// Script (object, on): fn_8011BDD8(object +0x5bf8, on != 0) unless that component is in state 1/2.
extern "C" void fn_8001884C(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    int on = fn_802AB650(a, b);
    char* c = F(char*, o, 0x5bf8);
    int st = F(int, c, 0x1b0);
    if (st == 2) {
    } else if (st == 1) {
    } else {
        fn_8011BDD8(c, on ? 1 : 0);
    }
}
