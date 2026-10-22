#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Hud { char pad[0xac]; S32 xac; S32 level; char pad2[0xc0 - 0xb4]; S32 xc0, xc4; char pad3[0xf4 - 0xc8]; S32 xf4; };
struct Level { char pad[0x20]; S32 mode; };
struct Game { char pad[0x3a0]; GP(Level) level; };
struct Start { S32 a; S32 level; S32 b, c; };
extern "C" {
extern GP(Hud) lbl_80404EDC;               // HUD
extern GP(Game) lbl_80404F64;              // game globals
extern S32 lbl_803C64B8[];
void fn_800680E4(void*, int, int);      // start a level
}

// Extras menu: start the selected level (mode 7).
extern "C" void fn_8004F184(char* m) {
    lbl_80404EDC->xac = 0;
    lbl_80404EDC->xc4 = 0;
    lbl_80404F64->level->mode = 7;
    fn_800680E4(lbl_80404F64, lbl_803C64B8[0] = lbl_80404EDC->level, 0);
    F(int, m, 0x78) = 1;
}
