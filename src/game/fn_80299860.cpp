#include "port/types.h"
#include "game/vtab.h"
struct Ent { S32 id; U32 fl; F32 f8; };
extern "C" { Ent* fn_80299A44(int id); extern F32 lbl_80383D3C[]; }
extern "C" int fn_80299860(int id)
{
    return fn_80299A44(id)->f8 != lbl_80383D3C[0];
}
