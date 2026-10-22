#include "port/types.h"
extern "C" {
extern char lbl_8035487C[];
void fn_8028D774(char*, void*, void*, int, int, int, float, float, float, float, int, int, int, int);
}
struct LevelInfo { S32 pad0; S32 world; };
struct Globals { char pad0[0x3a0]; GP(LevelInfo) info; };
extern "C" Globals* lbl_80404F64;
// Water splash effect at (a, b) in the water worlds 0, 3 and 5 (owns its literals).
extern "C" void fn_8007A1C0(void* o, void* a, void* b, int skip)
{
    if (skip == 0) {
        int w = lbl_80404F64->info->world;
        if (w == 0 || w == 3 || w == 5) fn_8028D774(lbl_8035487C, a, b, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
    }
}
