#include "port/types.h"
#include "game/vtab.h"
struct V { F32 x, y, z; };
extern "C" {
extern F32 lbl_80383BA4[];
extern char lbl_803D6414[], lbl_803D62D4[], lbl_803D62C4[];
int ParticleEmitter_Kill(void* o);
void IntrusiveList__Remove(void* l, void* p);
void IntrusiveList__PushFront(void* l, void* p);
}
struct Ent2 { U32 id; U32 fl; S32 k; char a[0x24]; F32 f30; char b[0x80]; GP(void) o; GFN(void, cb, (void*, unsigned)); GP(void) arg; };
extern "C" void Particle__FreeEntry(Ent2* e)
{
    if (e->o) ParticleEmitter_Kill(e->o);
    if (e->cb) e->cb(e->arg, e->id);
    float t = e->f30;
    float k = lbl_80383BA4[0];
    e->id = 0;
    if (t > k) IntrusiveList__Remove(lbl_803D6414 + e->k * 16, e);
    else IntrusiveList__Remove(lbl_803D62D4 + e->k * 16, e);
    IntrusiveList__PushFront(lbl_803D62C4, e);
    e->fl = 0;
}
