#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_802AB5A4(void* o, int i, float v);
void fn_802AB788(void* o, int i, int n);
}
extern "C" void fn_802AB988(void* o, int i, int n, float v)
{
    fn_802AB5A4(o, i, v);
    fn_802AB788(o, i, n);
}
