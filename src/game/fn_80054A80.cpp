#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gGame;              // HUD
extern GP(char) gWorld;              // game globals
extern char lbl_8034F4F0[];
extern F32 lbl_8034F4F8[];
char* fn_80055060(void*, const char*, int, int, int, int);
void PersistentData__SetValue(void*, const char*, int, int, int);
void fn_8006CBE0(void*, int);
void fn_80071A1C(void*, int);
void fn_80067674(void*, int, float);
void fn_800680E4(void*, int, int);      // start a level
}

// Find (or create) the warp record for (a, b) and go to its level.
extern "C" void fn_80054A80(GP(char)* out, int a, int b, int c) {
    if ((*out = fn_80055060(out, lbl_8034F4F0, b, a, 0, 7)) == 0) {
        PersistentData__SetValue(gGame + 0x15c, lbl_8034F4F0, b, a, c);
        *out = fn_80055060(out, lbl_8034F4F0, b, a, 0, 7);
    }
    if (F(int, *out, 0x38) == F(int, F(char*, gWorld, 0x3a0), 0x4)) {
        fn_8006CBE0(gWorld, 0);
    } else {
        fn_80071A1C(F(void*, gGame, 0x54a4), F(int, *out, 0x38));
        fn_80067674(gWorld, 1, lbl_8034F4F8[0]);
        fn_800680E4(gWorld, F(int, *out, 0x38), 0);
    }
}
