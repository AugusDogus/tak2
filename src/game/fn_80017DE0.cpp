#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* lbl_8040572C;              // camera
extern char* lbl_80404F64;              // game globals
float fn_802AB6B8(void*, void*);
int fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_8021467C(void*, int);          // camera mode object by id
extern int lbl_80404DFC;
}

// Script (n): add n to a global counter (n == 0 resets it); returns the counter.
extern "C" void fn_80017DE0(char* a, void* b) {
    int n = fn_802AB650(a, b);
    if (!n) lbl_80404DFC = 0;
    else lbl_80404DFC += n;
    fn_802AB564(a, b, lbl_80404DFC);
}
