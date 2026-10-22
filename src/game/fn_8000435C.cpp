#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct PMF8 { S32 a, b; };
extern "C" {
extern PMF8 lbl_80345014[], lbl_8034501C[];
extern char lbl_80345088[], lbl_80345198[], lbl_80345180[];
void fn_8013DBD8(void*, int, int);
}
// Callback member: vptr, owner, bound method pointer.
struct Cb { GP(void) vt; GP(char) owner; PMF8 fn; };

extern "C" char* fn_8000435C(char* p, int pa4, int pa5) {
    fn_8013DBD8(p, pa4, pa5);
    F(void*, p, 0x4) = lbl_80345088;
    Cb* a = &F(Cb, p, 0x110);
    a->vt = lbl_80345198;
    a->fn = lbl_80345014[0];
    a->owner = p;
    Cb* b = &F(Cb, p, 0x120);
    b->vt = lbl_80345180;
    b->fn = lbl_8034501C[0];
    b->owner = p;
    char* s = p + 0x8;
    F(Cb*, p, 0x8) = a;
    F(Cb*, s, 0xe4) = b;
    F(Cb*, s, 0x3c) = a;
    F(Cb*, s, 0x30) = a;
    return p;
}
