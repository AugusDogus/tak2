#include "port/types.h"
#include "game/vtab.h"
extern "C" int MemFree(void* p);
extern "C" void fn_802EED58(int u, void* p)
{
    if (p) MemFree(p);
}
