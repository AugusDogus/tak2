#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Hud { char pad[0xac]; S32 xac; S32 level; char pad2[0xc0 - 0xb4]; S32 xc0, xc4; char pad3[0xf4 - 0xc8]; S32 xf4; };
struct Level { char pad[0x20]; S32 mode; };
struct Game { char pad[0x3a0]; GP(Level) level; };
struct Start { S32 a; S32 level; S32 b, c; };
extern "C" {
extern GP(Hud) lbl_80404EDC;               // HUD
extern GP(Game) lbl_80404F64;              // game globals
extern Start lbl_803C64B4;
void fn_800680E4(void*, int, int);      // start a level
}

// Start level 0x34 (mode 4).
extern "C" void fn_8004F120(void) {
    lbl_80404EDC->xc0 = -1;
    lbl_803C64B4.level = 0x34;
    lbl_803C64B4.b = lbl_803C64B4.c = -1;
    lbl_80404EDC->xf4 = 0;
    lbl_80404F64->level->mode = 4;
    fn_800680E4(lbl_80404F64, lbl_803C64B4.level, 0);
}
