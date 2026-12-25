#include "port/types.h"
#include "game/vtab.h"
struct Vt { char a[0x28]; S16 h28; S16 pad; S32 p2c; };
struct O { S32 v0; GP(Vt) vt; };
extern "C" { void fn_80229490(void* p, int k); }
extern "C" void ZoneBox__DebugDraw(O* o)
{
    typedef int (*Fn)(void*);
    Fn f = (Fn)o->vt->p2c;
    if (f((char*)o + o->vt->h28)) fn_80229490((char*)o + 8, 0);
    else fn_80229490((char*)o + 8, 2);
}
