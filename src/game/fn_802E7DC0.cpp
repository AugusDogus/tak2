#include "port/types.h"
#include "game/vtab.h"
struct O { S32 v0; char a[0x28]; GP(S16) p2c; };
struct P { char a[2]; U16 h2; };
extern "C" int SurfacePairMap__GetCompactPairIndex(int a, int, int);
extern "C" void CollPart__WriteActiveRowData(O* o, int u, int v, P* p)
{
    int i = SurfacePairMap__GetCompactPairIndex(o->v0, u, v);
    if (i >= 0) o->p2c[i] = p->h2;
}
