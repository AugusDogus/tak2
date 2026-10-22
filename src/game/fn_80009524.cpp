#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404F64;
extern float lbl_80345980[], lbl_80345984[], lbl_80345988[], lbl_8034598C[], lbl_80345990[];
extern float lbl_80345994[], lbl_80345998[], lbl_8034599C[];
void fn_802AB5A4(void*, void*, float);
}
struct Profile { char data[0x12c]; S32 mode; };
extern "C" void fn_8000FC28(Profile* dst, const void* src);   // Profile copy constructor

// Script: return the colour (r, g, b) for the current profile mode.
extern "C" void fn_80009524(void* a, void* b) {
    char* g = lbl_80404F64;
    char* pl = 0;
    if (F(int, g, 0x3e4)) pl = F(char*, g, 0x3dc);
    Profile p;
    fn_8000FC28(&p, F(char*, pl, 0x438) + 0x10d4);
    float r, gr, bl;
    switch (p.mode) {
    case 2: r = lbl_80345980[0]; gr = lbl_80345984[0]; bl = lbl_80345988[0]; break;
    case 1: r = lbl_80345988[0]; gr = lbl_8034598C[0]; bl = lbl_80345990[0]; break;
    case 0:
    default: r = lbl_80345994[0]; gr = lbl_80345998[0]; bl = lbl_8034599C[0]; break;
    }
    fn_802AB5A4(a, b, r);
    fn_802AB5A4(a, b, gr);
    fn_802AB5A4(a, b, bl);
}
