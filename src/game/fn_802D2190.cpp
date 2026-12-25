#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void Sphere__RemoveFromParent(void* o);
void CMenuItem_AddChild(void* a, void* b);
}
extern "C" void fn_802D2190(void* o, void* p)
{
    Sphere__RemoveFromParent(o);
    if (p) CMenuItem_AddChild(p, o);
}
