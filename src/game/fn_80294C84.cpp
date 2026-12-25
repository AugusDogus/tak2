#include "port/types.h"
#include "game/vtab.h"
struct Ent { U32 id; U32 fl; char a[0x88]; F32 f90; S32 i94; char b[0x78]; };
extern "C" { extern GP(Ent) gParticleEmitters[]; }
extern "C" int Emitter__SetScale(unsigned h, int v, float f)
{
    Ent* e = &gParticleEmitters[0][h >> 16];
    if (e->id != h) return 0;
    e->f90 = f;
    e->i94 = v;
    return 1;
}
