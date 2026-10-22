#include "port/types.h"
#include "game/vtab.h"
struct Ov { char d[0x114]; S32 v114; char e[0x80];
    VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS3(g)
    virtual void s51();
    virtual void s52();
    virtual void s53();
};
extern "C" void fn_802D3D54(Ov* o)
{
    if (o->v114) o->s53();
    else o->s51();
}
