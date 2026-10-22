#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404F64;              // game globals
extern GP(char) lbl_80404EDC;              // globals 2
extern GP(char) lbl_80405788;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
extern char lbl_80346914[];             // "last_fade"
void* fn_80054FD4(void*, const char*);
void fn_80299610(void*, int, int);
}

// Script: fn_80299610(level value "last_fade", 0, 0).
extern "C" void fn_8001C4C0(void) { fn_80299610(fn_80054FD4(lbl_80404EDC + 0x15c, lbl_80346914), 0, 0); }
