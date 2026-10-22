#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404F64;
extern GP(char) lbl_80404EDC;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
void* fn_801BB8D8(int);                 // new
struct LevelInfo { char pad[0x20]; U32 flags; char pad2[0x10]; };
extern LevelInfo lbl_80399440[];

extern S32 lbl_803A150C[];
extern F32 lbl_80346A24[];
void* fn_800EF94C(void*, int, int, int, int, int, float);
}

// Script (player, n): create the player's 0x2c-byte HUD panel; side by side in levels with
// flag 0x2000, stacked otherwise.
extern "C" void fn_8001F6CC(char* a, void* b) {
    int i = fn_802AB650(a, b);
    int n = fn_802AB650(a, b);
    if (lbl_80399440[F(int, F(char*, lbl_80404F64, 0x3a0), 0x4)].flags & 0x2000)
        fn_800EF94C(fn_801BB8D8(0x2c), i, i * 0x12c + 0x20, 0x20, lbl_803A150C[i], n, lbl_80346A24[0]);
    else
        fn_800EF94C(fn_801BB8D8(0x2c), i, 0x20, i * 0xf0 + 0x20, lbl_803A150C[i], n, lbl_80346A24[0]);
}
