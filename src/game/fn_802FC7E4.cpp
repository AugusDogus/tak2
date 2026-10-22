#include "port/types.h"
extern "C" const float lbl_8038A858[]; extern "C" const float lbl_8038A85C[];
struct O { char pad[0x3d4]; S32 w; char p2[0x10]; GP(F32) arr; };
extern "C" float fn_802FC7E4(O* o, int x, int y, F32* acc) {
    if (x < 0 || x >= o->w || y < 0 || y >= o->w) return lbl_8038A858[0];
    *acc = *acc + lbl_8038A85C[0];
    return *(F32*)((char*)(int)o->arr + ((x + y * o->w) << 2));
}
