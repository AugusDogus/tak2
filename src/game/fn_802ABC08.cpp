#include "port/types.h"
#include "game/vtab.h"
struct Sl { char a[8]; S8 b8; S8 b9; S16 h0a; char c[0x1c]; GP(S32) v28; GP(char) v2c; GP(S32) v30; GP(char) v34; };
struct O { char a[0xf0]; GP(Sl) s[4]; };
extern "C" { int fn_802AB4C0(Sl* s, const char* name); }
extern "C" int fn_802ABC08(O* o, int i, const char* name)
{
    return fn_802AB4C0(o->s[i], name);
}
