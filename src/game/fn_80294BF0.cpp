#include "port/types.h"
#include "game/vtab.h"
struct Ent { U32 id; U32 fl; char a[0xbc]; GP(void) p; char b[0x48]; };
struct S { char a[0x430]; GP(Ent) tab; };
extern "C" {
extern S gParticleSystem;
int MemFree(void* p);
void SList__Remove(void* l, void* p);
void SList__PushFront(void* l, void* p);
}
extern "C" int ParticleEmitter_Kill(unsigned h)
{
    S* s = &gParticleSystem;
    Ent* e = &s->tab[h >> 16];
    if (e->id != h) return 0;
    int z = 0;
    e->id = z;
    if (e->fl & 0x200) {
        MemFree(e->p);
        e->p = 0;
    }
    SList__Remove((char*)s + 0x440, e);
    SList__PushFront((char*)s + 0x434, e);
    return 1;
}
