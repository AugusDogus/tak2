#include "port/types.h"
struct R { char pad[8]; S32 v; char pad2[0xc]; S32 h; };
extern "C" { extern GP(char) gEzInstances[]; }
extern "C" int EffectHandle__SetFlags(int h, int v)
{
    R* r = (R*)(gEzInstances[0] + ((unsigned)h >> 16) * 0x94);
    if (r->h != h) return 0;
    r->v = v;
    return 1;
}
