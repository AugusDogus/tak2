#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Hud { char pad[0xac]; S32 xac; S32 level; char pad2[0xc0 - 0xb4]; S32 xc0, xc4; char pad3[0xf4 - 0xc8]; S32 xf4; };
struct Level { char pad[0x20]; S32 mode; };
struct Game { char pad[0x3a0]; GP(Level) level; };
struct Start { S32 a; S32 level; S32 b, c; };
extern "C" {
extern GP(Hud) gGame;               // HUD
extern GP(Game) gWorld;              // game globals
extern S32 gRequestedLevel[];
void fn_800680E4(void*, int, int);      // start a level
}

// Extras menu: start the selected level (mode 7).
extern "C" void fn_8004F184(char* m) {
    gGame->xac = 0;
    gGame->xc4 = 0;
    gWorld->level->mode = 7;
    fn_800680E4(gWorld, gRequestedLevel[0] = gGame->level, 0);
    F(int, m, 0x78) = 1;
}
