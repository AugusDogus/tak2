#include "port/types.h"
#include "game/vtab.h"
struct P { S32 a; S32 b; };
struct O { P p[27]; S32 vd8; };
extern "C" void VertexDescList__Clear(O* o)
{
    int i = 27;
    int ff = 0xff;
    int z = 0;
    P* p = o->p;
    do {
        p->a = ff;
        p->b = z;
        p++;
    } while (--i);
    o->vd8 = 0;
}
