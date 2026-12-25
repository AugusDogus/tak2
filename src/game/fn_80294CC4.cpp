#include "port/types.h"
#include "game/vtab.h"
struct V { F32 x, y, z; };
struct Ent { U32 id; U32 fl; char a[8]; GP(V) p; V v; char b[0xf0]; };
extern "C" { extern GP(Ent) gParticleEmitters[]; }
extern "C" int Emitter__SetWorldPosition(unsigned h, V* v)
{
    Ent* e = &gParticleEmitters[0][h >> 16];
    if (e->id != h) return 0;
    e->v = *v;
    e->p = &e->v;
    return 1;
}
