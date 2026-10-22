#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct TypeId { U32 value, mask; };
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, S32*);
extern F32 lbl_803D5278[];  // frame time
float fn_8018D424(float);     // sinf

extern TypeId lbl_803C5D1C[];
int fn_800875B8(const char*);
}

static inline int StateIs(char* o, const char* name) {
    int st = F(int, o, 0x1fc);
    return st == fn_800875B8(name);
}

// Script (object, name): 1 if the object is of type lbl_803C5D1C in the state named name.
extern "C" void fn_8002C1D0(char* a, void* b) {
    int own = 0;
    char* o = fn_801D5FBC(a, b, 0);
    char* name = fn_802AB73C(a, b, &own);
    if ((F(unsigned, o, 0) & lbl_803C5D1C[0].mask) == lbl_803C5D1C[0].value && StateIs(o, name))
        fn_802AB564(a, b, 1);
    else
        fn_802AB564(a, b, 0);
}
