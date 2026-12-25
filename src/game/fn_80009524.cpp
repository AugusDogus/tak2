#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gWorld;
extern float lbl_80345980[], lbl_80345984[], lbl_80345988[], lbl_8034598C[], lbl_80345990[];
extern float lbl_80345994[], lbl_80345998[], lbl_8034599C[];
void ts_PushFloat(void*, void*, float);
}
struct Profile { char data[0x12c]; S32 mode; };
extern "C" int fn_8000FC28(Profile* dst, const void* src);   // Profile copy constructor

// Script: return the colour (r, g, b) for the current profile mode.
extern "C" void Bear__SetTrampolineDelayTimes(void* a, void* b) {
    char* g = gWorld;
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
    ts_PushFloat(a, b, r);
    ts_PushFloat(a, b, gr);
    ts_PushFloat(a, b, bl);
}
