#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void ts_PushInt(void* o, int i, int v);
void fn_802AB804(void* o, int i, int n);
}
extern "C" void fn_802ABA48(void* o, int i, int n, int v)
{
    ts_PushInt(o, i, v);
    fn_802AB804(o, i, n);
}
