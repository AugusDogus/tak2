#include "port/types.h"
extern "C" char* strcpy(char*, const char*);
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct S5 { char c[5]; };
struct S9 { char c[9]; };
extern "C" {
extern char lbl_8039A380[];
extern char lbl_8039A3F8[];
extern S5 lbl_8034F114;
extern S9 lbl_8034F11C;
}

// Fill in the default HUD settings.
extern "C" void fn_80052DA4(void*, char* s) {
    F(int, s, 0x0) = 1;
    F(int, s, 0x4) = 0x10;
    F(int, s, 0x18) = 0x10;
    F(int, s, 0x8) = 0x18;
    F(int, s, 0xc) = 1;
    F(int, s, 0x10) = 0;
    F(int, s, 0x34) = 0x76c;
    F(int, s, 0x38) = 0x258;
    F(int, s, 0x3c) = 0x438;
    F(int, s, 0x40) = 10;
    F(int, s, 0x44) = 0x15e;
    F(int, s, 0x48) = 0x708;
    F(int, s, 0x4c) = 0x32;
    F(int, s, 0x50) = 3;
    F(int, s, 0x54) = 0x7d0;
    F(int, s, 0x58) = 100;
    F(int, s, 0x5c) = 400;
    F(int, s, 0x60) = 0x226;
    F(int, s, 0x70) = 0x32;
    F(int, s, 0x20) = 0xc;
    F(int, s, 0x24) = 0x4650;
    F(char*, s, 0x2c) = lbl_8039A380;
    F(char*, s, 0x30) = lbl_8039A3F8;
    F(int, s, 0x28) = 0;
    strcpy(s + 0x74, "var\\");
    strcpy(s + 0xb4, "Tak2.vap");
}
