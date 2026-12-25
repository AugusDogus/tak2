#include "port/types.h"
struct Col { U32 v; };
struct T { char a[0x24]; S32 stride; char b[4]; GP(char) base; char c[8]; S32 off; };
struct O { char a[0x94]; S32 w; S32 h; char b[0x10]; GP(T) t; };
extern "C" void fn_802E49BC(O* o, Col* pv)
{
    Col v = *pv;
    for (int y = 0; y < o->h; y++)
        for (int x = 0; x < o->w; x++)
        {
            T* t = o->t;
            int i = (x + y * o->w) * t->stride + t->off;
            *(Col*)(t->base + i) = v;
        }
}
