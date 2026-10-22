#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) lbl_80404F64;
extern GP(char) lbl_80404E04;   // meters HUD
extern GP(char) lbl_80405778;   // object lists
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, S32*);

extern TypeId lbl_803C5D1C[];
}

// Script (object): 1 if the object is of type lbl_803C5D1C in state 0x5c.
extern "C" void fn_8001E538(char* a, void* b) {
    int r = 0;
    char* o = fn_801D5FBC(a, b, 1);
    if (o && (F(unsigned, o, 0) & lbl_803C5D1C[0].mask) == lbl_803C5D1C[0].value)
        r = F(int, o, 0x1fc) == 0x5c;
    fn_802AB564(a, b, r);
}
