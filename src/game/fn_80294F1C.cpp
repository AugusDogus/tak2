#include "port/types.h"
#include "game/vtab.h"
struct Ent { U32 id; U32 fl; char a[0x108]; };
extern "C" { extern GP(Ent) gParticleEmitters[]; }
extern "C" int fn_80294F1C(unsigned h)
{
    Ent* e = &gParticleEmitters[0][h >> 16];
    if (e->id != h) return 0;
    e->fl = e->fl | 0x20000;
    return 1;
}
