#include "port/types.h"
struct N { GP(void) h; S32 pad; S32 key; char pad2[0xa8]; GP(N) next; };
extern "C" {
extern GP(N) lbl_803D66F4[];
int fn_8028D2FC(int);
int ParticleEmitter_Kill(void*);
}
extern "C" void ParticleMgr__KillLibraryEmitters(int filter)
{
    int key = -1;
    if (filter) {
        key = fn_8028D2FC(filter);
        if (key == 0x14) return;
    }
    N* n = lbl_803D66F4[0];
    while (n) {
        N* cur = n;
        n = n->next;
        if (!filter || cur->key == key) ParticleEmitter_Kill(cur->h);
    }
}
