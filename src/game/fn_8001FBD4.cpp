#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) lbl_80404F64;
extern GP(char) lbl_80404EDC;
extern GP(char) lbl_80405778;
extern S32 lbl_803A150C[];   // player colours
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, S32*);
void* fn_801BB8D8(int);                 // new
int fn_8018E650(char*, const char*, ...);     // sprintf

void* fn_800EF000(void*, const char*, int, int, int, float, float);
}

// Script (round): show the "Round N" banner.
extern "C" void fn_8001FBD4(char* a, void* b) {
    char buf[0x40];
    fn_8018E650(buf, "Round %d", fn_802AB650(a, b) + 1);
    fn_800EF000(fn_801BB8D8(0x18), buf, 0x140, 0xdc, 0xff1010ff, 2.0f, 2.0f);
}
