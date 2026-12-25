#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404EDC;              // HUD
extern GP(char) lbl_80404F64;              // game globals
extern char lbl_8034F4F0[];
extern F32 lbl_8034F4F8[];
char* fn_80055060(void*, const char*, int, int, int, int);
void fn_80054EBC(void*, const char*, int, int, int);
void fn_8006CBE0(void*, int);
void fn_80071A1C(void*, int);
void fn_80067674(void*, int, float);
void fn_800680E4(void*, int, int);      // start a level
}

// Find (or create) the warp record for (a, b) and go to its level.
extern "C" void fn_80054A80(GP(char)* out, int a, int b, int c) {
    if ((*out = fn_80055060(out, lbl_8034F4F0, b, a, 0, 7)) == 0) {
        fn_80054EBC(lbl_80404EDC + 0x15c, lbl_8034F4F0, b, a, c);
        *out = fn_80055060(out, lbl_8034F4F0, b, a, 0, 7);
    }
    if (F(int, *out, 0x38) == F(int, F(char*, lbl_80404F64, 0x3a0), 0x4)) {
        fn_8006CBE0(lbl_80404F64, 0);
    } else {
        fn_80071A1C(F(void*, lbl_80404EDC, 0x54a4), F(int, *out, 0x38));
        fn_80067674(lbl_80404F64, 1, lbl_8034F4F8[0]);
        fn_800680E4(lbl_80404F64, F(int, *out, 0x38), 0);
    }
}
