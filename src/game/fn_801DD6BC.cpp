#include "port/types.h"
#include "game/vtab.h"
extern "C" void fn_802AB5A4(void* o, int ch, float v);
struct Blk { char d[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS6(h) virtual float Get(); };   // slot 62
// Pushes the float slot 62 of the owner's block returns.
extern "C" void fn_801DD6BC(char* o, int ch)
{
    float v = PORT_F(Blk*, o, 0xc8)->Get();
    fn_802AB5A4(o, ch, v);
}
