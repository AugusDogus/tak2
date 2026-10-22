#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, S32*);
void* fn_801BB8D8(int);
void fn_801BBA44(void*);
extern GP(char) lbl_80405780;
extern char lbl_80345F34[];
int fn_801CE3A8(void*, const char*, int);

extern TypeId lbl_803C5E8C[];
}

// Script (object): push (is type lbl_803C5E8C, field +0x858), or (0, -1) without an object.
extern "C" void fn_80024DA8(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 1);
    if (o) {
        fn_802AB564(a, b, (F(unsigned, o, 0) & lbl_803C5E8C[0].mask) == lbl_803C5E8C[0].value);
        fn_802AB564(a, b, F(int, o, 0x858));
    } else {
        fn_802AB564(a, b, 0);
        fn_802AB564(a, b, -1);
    }
}
