#include "port/types.h"
#include "game/vtab.h"
struct Vt { char a[0x28]; S16 h28; S16 pad; S32 p2c; };
struct O { S32 v0; GP(Vt) vt; char a[4]; char sub[8]; F32 f14; };
extern "C" { void fn_801BDB9C(void* p, int k, float f); }
extern "C" void ZoneSphere__DebugDraw(O* o)
{
    typedef int (*Fn)(void*);
    Fn f = (Fn)o->vt->p2c;
    if (f((char*)o + o->vt->h28)) fn_801BDB9C((char*)o + 8, 0, o->f14);
    else fn_801BDB9C((char*)o + 8, 2, o->f14);
}
