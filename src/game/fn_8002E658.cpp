#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* lbl_80404F64;
extern char* lbl_80404EDC;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);

int fn_8011A730(void*);
}

// Script (object, mode): 1 if the object's counter (+0x6524) exceeds 6 (mode 0) or 3 (mode 1),
// fn_8011A730 accepts it and its model has flag 0x40000.
extern "C" void fn_8002E658(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    int r;
    switch (fn_802AB650(a, b)) {
    case 0:
        if (F(int, o, 0x6524) <= 6) goto no;
        break;
    case 1:
        if (F(int, o, 0x6524) <= 3) goto no;
        break;
    default:
        goto no;
    }
    if (fn_8011A730(F(void*, o, 0x5bf8)) == 0) goto no;
    r = 1;
    if (!(F(unsigned, F(char*, o, 0x80), 0x104) & 0x40000)) {
    no:
        r = 0;
    }
    fn_802AB564(a, b, r);
}
