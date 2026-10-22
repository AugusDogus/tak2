#include "port/types.h"
#include "game/vtab.h"
struct Ent { char a[0x24]; S32 v24; };
extern "C" { Ent* fn_80299A44(int id); }
extern "C" void fn_8029992C(int v, int id)
{
    fn_80299A44(id)->v24 = v;
}
