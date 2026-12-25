#include "port/types.h"
#include "game/vtab.h"
struct T { char a[0x24]; S32 v24; char b[4]; S32 v2c; };
struct U { GP(GP(T)) pp; S32 v4; };
struct O { char a[0xc]; GP(char) p; };
extern "C" int SecondaryModel__GetVertexPosition(O* o, int i)
{
    U* u = *(GP(U)*)(o->p + i * 0x24);
    T* t = *u->pp;
    return t->v2c + u->v4 * t->v24;
}
