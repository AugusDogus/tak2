#include "port/types.h"
struct Obj { S32 x0; U32 flags; char pad08[0xbc]; GP(Obj) next; };
struct Bucket { GP(Obj) head; S32 pad[3]; };
struct Mgr { char pad[0x20]; Bucket buckets[20]; char pad160[0x4a0]; S32 count; S32 x604; };
extern "C" Mgr gParticleSystem;
// Count the objects and clear their 0x800 flag.
extern "C" void ParticleMgr__ResetRenderState(void)
{
    Mgr* m = &gParticleSystem;
    m->count = 0;
    m->x604 = 0;
    for (int i = 0; i <= 0x13; i++) {
        for (Obj* o = m->buckets[i].head; o; o = o->next) {
            gParticleSystem.count++;
            o->flags &= ~0x800;
        }
    }
}
