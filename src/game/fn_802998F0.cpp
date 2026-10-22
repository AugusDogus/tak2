#include "port/types.h"
#include "game/vtab.h"
struct Ent { char a[0x14]; S32 v14; };
extern "C" { Ent* fn_80299A44(int id); }
extern "C" S32* fn_802998F0(S32* out, int id)
{
    *out = fn_80299A44(id)->v14;
    return out;
}
