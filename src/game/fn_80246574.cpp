#include "port/types.h"
#include "game/vtab.h"
struct V4 { S32 a, b, c, d; };
struct Ob { char d[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS6(e) virtual void Changed(); };   // vptr at +0x30, slot 38
// Copies the pending record (+0x54) over the current one (+0x1c); when its first word changed notifies the owner (+0).
extern "C" void fn_80246574(char* o)
{
    int v = PORT_F(S32, o, 0x54);
    int ch = 1;
    if (v == PORT_F(S32, o, 0x1c)) ch = 0;
    PORT_F(V4, o, 0x1c) = PORT_F(V4, o, 0x54);
    if (ch) PORT_F(Ob*, o, 0)->Changed();
}
