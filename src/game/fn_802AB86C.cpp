#include "port/types.h"
#include "game/vtab.h"
struct Sl { char a[8]; S8 b8; S8 b9; U16 h0a; char c[0x1c]; GP(F32) v28; GP(char) v2c; GP(S32) v30; GP(char) v34; };
struct O { char a[0xf0]; GP(Sl) s[4]; };
extern "C" { int ts_FindVar(Sl* s, const char* name); }
extern "C" void Script__PushVariable(O* o, int i, const char* name)
{
    Sl* s = o->s[i];
    int idx = ts_FindVar(s, name);
    if (idx != -1) {
        s->b8 = s->b8 + 1;
        ((F32*)s->v30)[s->b8] = s->v28[idx];
        char fl = s->v2c[idx];
        s->v34[s->b8] = fl;
    }
}
