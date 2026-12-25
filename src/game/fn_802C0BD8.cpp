#include "port/types.h"
#include "game/vtab.h"
struct O { GP(void) p0; };
extern "C" { void fn_802C0EAC(void* p, int a); }
extern "C" void SwooshStreak__DestroyResource(O* o, int flag)
{
    if (o->p0) fn_802C0EAC(o->p0, 3);
    if (flag & 1) delete o;
}
