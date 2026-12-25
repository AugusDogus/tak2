#include "port/types.h"
#include "game/vtab.h"
struct Ent { char a[8]; U32 fl; char b[0xc]; U32 id; char c[0x78]; };
extern "C" { extern GP(Ent) gEzInstances[]; }
extern "C" int EffectHandle__SetFrontPriority(unsigned h)
{
    Ent* e = &gEzInstances[0][h >> 16];
    if (e->id != h) return 0;
    e->fl = e->fl | 0x40;
    return 1;
}
