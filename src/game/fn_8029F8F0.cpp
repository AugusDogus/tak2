#include "port/types.h"
struct R { char pad[8]; U32 flags; char pad2[0xc]; S32 h; };
struct Pool { S32 a; GP(R) recs; };
extern "C" { extern GP(char) gEzInstances[]; }
extern "C" int EffectHandle__ClearFrontPriority(int h)
{
    R* r = (R*)(gEzInstances[0] + ((unsigned)h >> 16) * 0x94);
    if (r->h != h) return 0;
    r->flags &= ~0x40;
    return 1;
}
