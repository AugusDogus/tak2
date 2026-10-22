#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_802AB564(void* o, int i, int v);
void fn_802AB788(void* o, int i, int n);
}
extern "C" void fn_802AB940(void* o, int i, int n, int v)
{
    fn_802AB564(o, i, v);
    fn_802AB788(o, i, n);
}
