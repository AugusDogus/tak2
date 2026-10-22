#include "port/types.h"
#include "game/vtab.h"
struct T { char a[0x24]; S32 v24; char b[4]; S32 v2c; char c[8]; S32 v38; };
struct O { char a[0x94]; S32 w; S32 h; char b[0x10]; GP(T) t; };
extern "C" void fn_802E49BC(O* o, S32* pv)
{
    int v = *pv;
    int y = 0;
    if (y >= o->h) return;
    do {
        int x = 0;
        int y1 = y + 1;
        int w = o->w;
        if (x < w) {
            int vv = v;
            do {
                T* t = o->t;
                int idx = (x + y * w) * t->v24 + t->v38;
                *(S32*)((char*)t->v2c + idx) = vv;
                x++;
                w = o->w;
            } while (x < w);
        }
        y = y1;
    } while (y < o->h);
}
