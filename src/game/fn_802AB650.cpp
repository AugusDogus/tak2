#include "port/types.h"
#include "game/vtab.h"
struct Sl { char a[8]; S8 b8; S8 b9; U16 h0a; char c[0x1c]; GP(F32) v28; GP(char) v2c; GP(S32) v30; GP(char) v34; };
struct O { char a[0xf0]; GP(Sl) s[4]; };
extern "C" int fn_802AB650(O* o, int i)
{
    Sl* s = o->s[i];
    float f = ((F32*)s->v30)[s->b8];
    int r;
    if (s->v34[s->b8] == 2) r = (int)f;
    else r = *(S32*)&f;
    s->b8 = s->b8 - 1;
    return r;
}
