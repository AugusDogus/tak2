#include "port/types.h"
extern "C" { void fn_801CC3CC(void* g, void* o); extern char gDataPath[]; }
struct E { char pad[0x14]; U32 f14; };
struct O { char pad[0x84]; U32 fl; GP(E) p88; S32 p8c; };
extern "C" void PartitionVolume__SetActive(O* o, int on) {
    if (on != (int)((o->fl >> 1) & 1)) {
        E* e = o->p88;
        if (on) e->f14 = e->f14 & ~0x40000000;
        else e->f14 = e->f14 | 0x40000000;
        if (on) {
            o->fl = o->fl | 2;
            if (o->p8c != -1) fn_801CC3CC(gDataPath, o);
        } else o->fl = o->fl & ~2;
    }
}
