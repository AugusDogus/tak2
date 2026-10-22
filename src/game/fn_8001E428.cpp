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

extern TypeId lbl_803C5D5C[], lbl_803C5D1C[];
void fn_800F131C(char*, int, int, int);
}

// Script (object, value, a, b, -): feed a meter: for the player in level 24 call
// fn_800F131C(hud, b, a); for type lbl_803C5D1C objects in state 0x25/0x23 set meter 0x240/0x45c.
extern "C" void fn_8001E428(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    float v = fn_802AB6B8(a, b);
    int p1 = fn_802AB650(a, b);
    int p2 = fn_802AB650(a, b);
    int p3 = fn_802AB650(a, b);
    char* h = lbl_80404E04;
    if (h) {
        if ((F(unsigned, o, 0) & lbl_803C5D5C[0].mask) == lbl_803C5D5C[0].value) {
            if (F(int, F(char*, lbl_80404F64, 0x3a0), 0x4) == 0x18) fn_800F131C(h, p2, p1, p3);
        } else if ((F(unsigned, o, 0) & lbl_803C5D1C[0].mask) == lbl_803C5D1C[0].value) {
            if (F(int, o, 0x1fc) == 0x25) F(float, h, 0x240) = v;
            else if (F(int, o, 0x1fc) == 0x23) F(float, h, 0x45c) = v;
        }
    }
}
