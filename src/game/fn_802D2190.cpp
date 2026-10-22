#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_802D22FC(void* o);
void fn_802D2230(void* a, void* b);
}
extern "C" void fn_802D2190(void* o, void* p)
{
    fn_802D22FC(o);
    if (p) fn_802D2230(p, o);
}
