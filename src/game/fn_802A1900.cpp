#include "port/types.h"
#include "game/vtab.h"
struct V { S32 x, y, z; };
struct P { char a[2]; U16 h2; F32 f4; U8 b8; char c[3]; F32 fc; };
struct O { char a[8]; U32 fl; S32 v0c; char b[8]; GP(V) v18; V v1c; F32 f28; F32 f2c; };
extern "C" {
float fn_802A5174(float f, int b);
void fn_802A19BC(O* o, P* p);
void fn_802A1B94(O* o, P* p);
}
extern "C" void fn_802A1900(O* o, P* p, int v, V* pos, int flag)
{
    o->v0c = v;
    if (flag) {
        o->v18 = &o->v1c;
        o->v1c = *pos;
    } else {
        o->v18 = pos;
    }
    o->f28 = fn_802A5174(p->f4, p->b8);
    o->f2c = p->fc * p->fc;
    unsigned fl = p->h2 & 7;
    fl |= 0x18;
    o->fl = fl;
    switch (fl & 7) {
    case 0: fn_802A19BC(o, p); break;
    case 1: fn_802A1B94(o, p); break;
    }
}
