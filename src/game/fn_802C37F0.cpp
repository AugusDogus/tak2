#include "port/types.h"
#include "game/vtab.h"
struct E { char a[0x5c]; };
struct O { char a[8]; GP(E) e; S32 n; char b[4]; S32 cur; };
extern "C" E* CollisionVolumeSet__Next(O* o)
{
    int c = o->cur + 1;
    o->cur = c;
    if (c < o->n) return (E*)((char*)o->e + c * 0x5c);
    return 0;
}
