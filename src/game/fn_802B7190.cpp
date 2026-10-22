#include "port/types.h"
#include "game/vtab.h"
struct O { char a[8]; S16 h8; S16 ha; S16 hc; S16 he; GP(void) v10; GP(void) v14; F32 f18, f1c, f20, f24, f28, f2c; };
extern "C" {
extern S32 lbl_804058C8;
extern F32 lbl_80384878[];
void fn_802B742C(O* o, int v);
void fn_802B74D4(O* o);
}
extern "C" O* fn_802B7190(O* o, void* a, void* b, int c, short d)
{
    float k = lbl_80384878[0];
    int fl = lbl_804058C8;
    o->ha = d;
    o->hc = -1;
    o->v10 = b;
    o->v14 = a;
    o->f2c = k;
    o->he = 0;
    o->h8 = d;
    o->f18 = k;
    o->f1c = k;
    o->f20 = k;
    o->f24 = k;
    o->f28 = k;
    if (fl) o->he = 2;
    fn_802B742C(o, c);
    fn_802B74D4(o);
    return o;
}
