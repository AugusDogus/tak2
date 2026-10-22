#include "port/types.h"
#include "game/vtab.h"
struct Ov { char d[0x198];
    VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS8(h) VS8(i) VS1(j)
    virtual int s73();
};
extern "C" int fn_802D4004(Ov* o)
{
    return o->s73() ^ 1;
}
