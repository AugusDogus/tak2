#include "port/types.h"
#include "game/vtab.h"
struct Ent { char a[16]; U16 v; char b[6]; U32 id; char c[120]; };
extern "C" { extern GP(Ent) gEzInstances[]; }
extern "C" int EffectHandle__GetTexBind(unsigned h)
{
    Ent* e = &gEzInstances[0][h >> 16];
    if (e->id != h) return 0;
    return e->v;
}
