#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) lbl_80404F64;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);

}
struct Anim {
    char pad[0x48];
    virtual void v0();
    virtual int State();   // +0x10
};

// Script (test, object, anim): evaluate a condition about the object (model kind at
// +0x80 -> +0xf0 -> +0xa, flags) or its animation; push 1 or 0.
extern "C" void fn_800273D4(char* a, void* b) {
    int r = 0;
    int test = fn_802AB650(a, b);
    char* o = PORT_PTR(char, fn_802AB650(a, b));
    char* an = PORT_PTR(char, fn_802AB650(a, b));
    short kind = F(short, F(char*, F(char*, o, 0x80), 0xf0), 0xa);
    switch (test) {
    case 0: if (F(Anim*, an, 0)->State() == 0) r = 1; break;
    case 1: if (F(Anim*, an, 0)->State() == 1) r = 1; break;
    case 2: if (F(int, o, 0x1e0) & 8) r = 1; break;
    case 3: if (kind == 0x5600 || kind == 0x5601) r = 1; break;
    case 4: if (kind == 0x4400 || kind == 0x4401) r = 1; break;
    case 5: if (kind == 0x3f00) r = 1; break;
    case 6: if (kind == 0x3e04) r = 1; break;
    case 7: break;
    case 8: if (kind == 0x3e05 || kind == 0x3e06) r = 1; break;
    case 9: if (F(int, F(char*, an, 0), 0) == 0x24) r = 1; break;
    }
    int v = 0;
    if (r) v = 1;
    fn_802AB564(a, b, v);
}
