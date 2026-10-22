#include "port/types.h"
struct P { S32 a, b; };
struct O { P pairs[19]; F32 f[17]; S32 i0dc; S32 i0e0; S32 i0e4; GP(char) vt; };
extern "C" {
extern char lbl_80379218[];
extern F32 lbl_8037862C[];
}
extern "C" O* fn_801AADF0(O* o)
{
    float c = lbl_8037862C[0];
    o->vt = lbl_80379218;
    for (int i = 0; i < 17; i++) o->f[i] = c;
    o->i0dc = 1;
    o->i0e0 = 0;
    for (int i = 0; i < 19; i++) {
        o->pairs[i].a = 0;
        o->pairs[i].b = 0;
    }
    o->i0e4 = 1;
    return o;
}
