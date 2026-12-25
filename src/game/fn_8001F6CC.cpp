#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gWorld;
extern GP(char) gGame;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
void* Heap_New(int);                 // new
struct LevelInfo { char pad[0x20]; U32 flags; char pad2[0x10]; };
extern LevelInfo gLevels[];

extern S32 lbl_803A150C[];
extern F32 lbl_80346A24[];
void* fn_800EF94C(void*, int, int, int, int, int, float);
}

// Script (player, n): create the player's 0x2c-byte HUD panel; side by side in levels with
// flag 0x2000, stacked otherwise.
extern "C" void DinkyGames__ShowScore(char* a, void* b) {
    int i = ts_PopInt(a, b);
    int n = ts_PopInt(a, b);
    if (gLevels[F(int, F(char*, gWorld, 0x3a0), 0x4)].flags & 0x2000)
        fn_800EF94C(Heap_New(0x2c), i, i * 0x12c + 0x20, 0x20, lbl_803A150C[i], n, lbl_80346A24[0]);
    else
        fn_800EF94C(Heap_New(0x2c), i, 0x20, i * 0xf0 + 0x20, lbl_803A150C[i], n, lbl_80346A24[0]);
}
