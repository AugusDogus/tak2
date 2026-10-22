#include "port/types.h"
struct E { S32 a; char b[0x10]; };
extern "C" E lbl_803C60B0[];
extern "C" char* fn_800F747C(char* p, S32* a, S32* out) { *out = *a - 1; if (*out < 0) *out = 0x27; if (*a == PORT_F(S32, p, 0x198) || !lbl_803C60B0[*out].a) { *out = -1; return lbl_803C60B0[*a].b; } return lbl_803C60B0[*out].b; }
