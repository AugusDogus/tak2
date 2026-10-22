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

}

// Script: arena id (200..202) of the current level, or 0.
extern "C" void fn_8001FD4C(char* a, void* b) {
    switch (F(int, F(char*, lbl_80404F64, 0x3a0), 0x4)) {
    case 0x19: fn_802AB564(a, b, 0xc8); break;
    case 0x1b: fn_802AB564(a, b, 0xc9); break;
    case 0x1a: fn_802AB564(a, b, 0xca); break;
    default: fn_802AB564(a, b, 0); break;
    }
}
