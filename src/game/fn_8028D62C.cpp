#include "port/types.h"
struct N { GP(void) h; char pad[4]; S32 key; char pad2[0xa8]; GP(N) next; U16 id; };
extern "C" {
extern GP(N) lbl_803D66F4[];
int fn_8028D2FC(int);
int ParticleEmitter_Kill(void*);
}
extern "C" void ParticleMgr__KillGroupEmitters(int a, int b)
{
    int key = -1;
    if (b) {
        key = fn_8028D2FC(b);
        if (key == 0x14) return;
    }
    N* n = lbl_803D66F4[0];
    while (n) {
        N* cur = n;
        n = n->next;
        if (cur->id != a) continue;
        if (!b || cur->key == key) ParticleEmitter_Kill(cur->h);
    }
}
