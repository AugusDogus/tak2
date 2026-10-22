#include "port/types.h"
#include "game/vtab.h"
extern "C" void fn_801BAC74(void* p);
extern "C" void fn_802EED58(int u, void* p)
{
    if (p) fn_801BAC74(p);
}
