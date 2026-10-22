#include "port/types.h"
extern "C" const float lbl_80381F18[];
extern "C" const float lbl_80381F1C[];
struct Pair { F32 a, b; };
// Reset all 256 entries to the default pair.
extern "C" void fn_8026B090(Pair* t)
{
    for (int i = 0; i < 0x100; i++) {
        t[i].a = lbl_80381F18[0];
        t[i].b = lbl_80381F1C[0];
    }
}
