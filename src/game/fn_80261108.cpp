#include "port/types.h"
#include "game/vtab.h"
struct Sb { char d[0x28]; VS8(a) virtual int Query(); };   // vptr at +0x28, slot 8
// Queries the child (+0x80); 0 when none.
extern "C" int StreamQueue__GetStreamError(char* o)
{
    Sb* c = PORT_F(Sb*, o, 0x80);
    int r;
    if (!c) r = 0;
    else r = c->Query();
    return r;
}
