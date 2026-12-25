#include "port/types.h"
#include "game/vtab.h"
struct Ent { S32 id; U32 fl; };
extern "C" { Ent* fn_80299A44(int id); int fn_80299860(int id); }
extern "C" int Fade__IsFadingOut(int id)
{
    int r = 0;
    if (!(fn_80299A44(id)->fl & 0x40))
        if (fn_80299860(id)) r = 1;
    return r;
}
