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

extern F32 lbl_80347194[];
extern char lbl_8036E808[];   // vtable
}

struct NamedVal {
    char d[0x10];
    NamedVal(char* name, float v) {
        F(float, this, 0x0) = lbl_80347194[0];
        F(void*, this, 0x4) = lbl_8036E808;
        F(char*, this, 0x8) = name;
        F(float, this, 0xc) = v;
    }
};

// Script (name, value): push a new 0x10-byte named-value object (vptr +4). Note: an owned
// name is freed while the object still points at it.
extern "C" void fn_80024A20(char* a, void* b) {
    int own;
    char* name = fn_802AB73C(a, b, &own);
    float v = fn_802AB6B8(a, b);
    NamedVal* n = new NamedVal(name, v);
    if (own && name) delete[] name;
    fn_802AB564(a, b, (int)n);
}
