#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x24]; S32 v24; S32 v28; char b[4]; S32 v30; };
extern "C" int fn_802C1074(O* o, int a, int b);
extern "C" int VertexBuffer__Configure(O* o, int n, int a, int b)
{
    fn_802C1074(o, a, b);
    o->v28 = n;
    o->v30 = o->v24 * n;
    return 1;
}
