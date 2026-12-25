#include "port/types.h"
#include "game/vtab.h"
struct Sl { char a[8]; S8 b8; S8 b9; U16 h0a; char c[0x1c]; GP(F32) v28; GP(char) v2c; GP(S32) v30; GP(char) v34; };
struct O { char a[0xf0]; GP(Sl) s[4]; };
extern "C" {
int ts_FindVar(Sl* s, const char* name);
void fn_802ABD80(Sl* s, int idx);
}
extern "C" void Script__PopToVariable(O* o, int i, const char* name)
{
    Sl* s = o->s[i];
    int idx = ts_FindVar(s, name);
    if (idx != -1) {
        fn_802ABD80(s, idx);
        unsigned char k = s->b8;
        s->b8 = k - 1;
        s->v28[idx] = ((F32*)s->v30)[(signed char)k];
    }
}
