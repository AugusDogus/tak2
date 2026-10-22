#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Start { S32 a; S32 level; S32 prev; char pad[0x20 - 0xc]; S16 x20, x22; };
extern "C" {
extern Start lbl_803C64B4;
extern GP(char) lbl_80404EDC;              // HUD
extern char lbl_8034F20C[];
void fn_80055000(void*, const char*, unsigned int);   // store a flag word by name
}

// Start a new game: copy the HUD settings into the game state.
extern "C" void fn_800537C4(char* h) {
    lbl_803C64B4.prev = lbl_803C64B4.level;
    char* hud = lbl_80404EDC;
    lbl_803C64B4.x20 = F(int, h, 0x11c) = F(int, hud, 0xf4);
    lbl_803C64B4.x22 = F(int, h, 0x120) = F(int, hud, 0xf8);
    F(int, h, 0x124) = 1;
    F(int, h, 0x114) = 0;
    F(int, h, 0x138) = 0;
    F(int, h, 0x128) = 0;
    fn_80055000(h + 0x15c, lbl_8034F20C, F(int, h, 0x54a8));
}
