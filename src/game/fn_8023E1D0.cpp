#include "port/types.h"
#include "game/vtab.h"
struct Ob { char d[0x30]; VS8(a) VS6(b) virtual void Go(); };   // vptr at +0x30, slot 14
// Calls the virtual on every entry's object (+0) that is enabled (+0x94); entries are linked by +0x14.
extern "C" void fn_8023E1D0(char* o)
{
    char* n = PORT_F(char*, o, 0);
    if (n) do {
        Ob* x = PORT_F(Ob*, n, 0);
        if (PORT_F(S32, (char*)x, 0x94)) x->Go();
        n = PORT_F(char*, n, 0x14);
    } while (n);
}
