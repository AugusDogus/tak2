#include "port/types.h"
#include "game/vtab.h"
struct Ob { char d[0x60]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS2(f) virtual int Make(); };   // vptr at +0x60, slot 42
// Creates the next entry (up to 4 stored from +0x10) through the virtual; returns whether one was added.
extern "C" int fn_8025F480(char* o, int p)
{
    if (p && PORT_F(S32, o, 0xc) != 4) {
        int v = ((Ob*)o)->Make();
        char* t = o + 0x10;
        PORT_F(S32, t, PORT_F(S32, o, 0xc) * 4) = v;
        int n = PORT_F(S32, o, 0xc);
        if (PORT_F(S32, t, n * 4)) {
            PORT_F(S32, o, 0xc) = n + 1;
            return 1;
        }
    }
    return 0;
}
