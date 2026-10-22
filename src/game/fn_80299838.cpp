#include "port/types.h"
#include "game/vtab.h"
struct Ent { S32 id; U32 fl; };
extern "C" { Ent* fn_80299A44(int id); }
extern "C" int fn_80299838(int id)
{
    return (fn_80299A44(id)->fl >> 7) & 1;
}
