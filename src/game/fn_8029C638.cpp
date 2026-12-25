#include "port/types.h"
#include "game/vtab.h"
struct Hdl { char d[0x18]; virtual ~Hdl(); };
struct Obj { char a[0x344]; S32 h344; GP(Hdl) h348; };
extern "C" { void SwooshStreak__DestroyResource(int h, int a); }
extern "C" void fn_8029C638(Obj* o)
{
    if (o->h344) {
        SwooshStreak__DestroyResource(o->h344, 3);
        o->h344 = 0;
    }
    if (o->h348) {
        delete o->h348;
        o->h348 = 0;
    }
}
