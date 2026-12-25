#include "port/types.h"
#include "game/vtab.h"
struct Ent { U32 id; U32 fl; char a[0x60]; F32 f68; F32 f6c; char b[0x38]; F32 fa8; char c[0x64]; };
extern "C" {
extern GP(Ent) gParticleEmitters[];
void Emitter__FreeParticles(void* e, float);
}
extern "C" int Emitter__SetEmitRate(unsigned h, float v, int k)
{
    Ent* e = &gParticleEmitters[0][h >> 16];
    if (e->id != h) return 0;
    if ((e->fl & 7) == 5) {
        Emitter__FreeParticles(e, v);
    } else {
        if (!k) e->fa8 = v;
        float old = e->f68;
        e->f6c = v;
        if (old > v) e->f68 = v;
    }
    return 1;
}
