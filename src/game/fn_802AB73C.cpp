#include "port/types.h"
#include "game/vtab.h"
struct Sl { char a[8]; S8 b8; S8 b9; U16 h0a; char c[0x1c]; GP(F32) v28; GP(char) v2c; GP(S32) v30; GP(char) v34; };
struct O { char a[0xf0]; GP(Sl) s[4]; };
extern "C" int ts_PopString(O* o, int i, S32* out)
{
    Sl* s = o->s[i];
    *out = s->v34[s->b8] == 4;
    unsigned char k = s->b8;
    s->b8 = k - 1;
    return s->v30[(signed char)k];
}
