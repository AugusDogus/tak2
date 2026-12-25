#include "port/types.h"
struct R { char pad[0x14]; S16 s; S16 pad2; S32 h; };
extern "C" { extern GP(char) gEzInstances[]; }
extern "C" int EffectHandle__SetPriority(int h, int v)
{
    R* r = (R*)(gEzInstances[0] + ((unsigned)h >> 16) * 0x94);
    if (r->h != h) return 0;
    r->s = v;
    return 1;
}
