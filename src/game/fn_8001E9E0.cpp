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

void fn_800F18B4(char*, int);
}

// Script (mode): set the meters HUD mode (0 means 2).
extern "C" void fn_8001E9E0(char* a, void* b) {
    int m = fn_802AB650(a, b);
    char* h = lbl_80404E04;
    if (h) {
        if (m == 0) m = 2;
        fn_800F18B4(h, m);
    }
}
