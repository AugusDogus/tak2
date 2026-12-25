#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x2c]; S32 v2c; char b[8]; S32 m[10]; S32 v60; char c[0x24]; S32 v88; };
extern "C" O* fn_802C0E68(O* o)
{
    int m = -1;
    int z = 0;
    
    
    o->v2c = z;
    o->m[2] = m;
    o->m[0] = m;
    o->m[1] = m;
    o->m[3] = m;
    o->m[4] = m;
    o->m[5] = m;
    o->m[6] = m;
    o->m[7] = m;
    o->m[8] = m;
    o->m[9] = m; o->v60 = m; o->v88 = z;
    return o;
}
