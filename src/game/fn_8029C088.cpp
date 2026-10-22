#include "port/types.h"
#include "game/vtab.h"
struct Obj { char a[0x324]; S32 v; };
extern "C" { Obj* fn_8029ABE0(unsigned h); }
extern "C" void fn_8029C088(unsigned h, int v)
{
    Obj* o = fn_8029ABE0(h);
    if (o) o->v = v;
}
