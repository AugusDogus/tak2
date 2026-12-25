#include "port/types.h"
#include "game/vtab.h"
struct S { char a[0x474]; U32 p1; char b[4]; U32 p2; };
extern "C" {
extern S gParticleSystem;
void DCFlushRangeNoSync(void* p, unsigned n);
}
extern "C" int ParticleMgr__FlushVertexBuffers(void)
{
    S* s = &gParticleSystem;
    if (s->p1) {
        DCFlushRangeNoSync((void*)(s->p1 & ~31), 0x25a0);
        DCFlushRangeNoSync((void*)(s->p2 & ~31), 0x340);
    }
}
