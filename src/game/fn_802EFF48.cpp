#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x18]; S32 v18; };
extern "C" {
void fn_802F0238(void* a, O* o);
void LeafSystem__ShowCluster(void* a, O* o);
}
extern "C" void fn_802EFF48(void* a, O* o)
{
    o->v18 = 1;
    fn_802F0238(a, o);
    LeafSystem__ShowCluster(a, o);
}
