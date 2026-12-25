#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int fn_8028D0F0(int a, S32* o1, S32* o2);
int fn_80293114(int a, int b, int c, int d, int e, int f, int g, int h, int i, int j);
}
extern "C" int ParticleEmitter_Create(int a, int b, int c, int d, int e, int f, int g, int h, int s1)
{
    int o1;
    int o2;
    int r;
    if (fn_8028D0F0(a, &o1, &o2)) r = fn_80293114(o1, o2, b, c, d, e, f, g, h, s1);
    else r = 0;
    return r;
}
