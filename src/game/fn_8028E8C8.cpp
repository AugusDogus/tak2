#include "port/types.h"
struct Ids { char pad[0x524]; S32 wrapped; U16 next; };
extern "C" {
extern Ids gParticleSystem;
int ParticleMgr__IsGroupIdInUse(int);                     // id in use
}
// Next free id (0x9000-0x9fff, wrapping).
extern "C" unsigned short ParticleMgr__AllocateGroupId(void)
{
    Ids* g = &gParticleSystem;
    if (g->next > 0x9fff) {
        g->wrapped = 1;
        g->next = 0x9000;
    }
    while (ParticleMgr__IsGroupIdInUse(gParticleSystem.next)) gParticleSystem.next++;
    return gParticleSystem.next++;
}
