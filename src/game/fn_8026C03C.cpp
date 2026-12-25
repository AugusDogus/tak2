#include "port/types.h"
#include "game/vtab.h"
extern "C" { extern GP(char) gPathMgr; }
struct Ob { char d[0x98]; virtual void Free(int flags); };   // vptr at +0x98, slot 0
// Destroys the global registry.
extern "C" void PathManager__DestroyInstance(void)
{
    Ob* g = (Ob*)gPathMgr;
    if (g) g->Free(3);
    gPathMgr = 0;
}
