#include "port/types.h"
#include "game/vtab.h"
struct Ent { U32 id; U32 fl; char a[0x84]; F32 f8c; char b[0x80]; };
extern "C" { extern GP(Ent) gParticleEmitters[]; }
extern "C" int fn_80294D88(unsigned h, float f)
{
    Ent* e = &gParticleEmitters[0][h >> 16];
    if (e->id != h) return 0;
    e->f8c = f;
    return 1;
}
