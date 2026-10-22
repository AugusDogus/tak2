#include "port/types.h"
#include "game/vtab.h"
struct Rw { S32 a; S32 b; S32 c; };
struct Tb { Rw r[7]; };
struct G { char a[8]; Tb t[1]; };
extern "C" { extern G lbl_803DABB8; }
extern "C" void fn_802B2524(int i, int j)
{
    lbl_803DABB8.t[i].r[j].a = 1;
}
