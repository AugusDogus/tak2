#include "port/types.h"
#include "game/vtab.h"
struct Ob { char d[0x30]; VS8(a) VS4(b) virtual void Go(); };   // vptr at +0x30, slot 12
// Calls the virtual on every entry's object (+0); entries are linked by +0x14.
extern "C" void fn_8023E34C(char* o)
{
    char* n = PORT_F(char*, o, 0);
    if (n) do {
        PORT_F(Ob*, n, 0)->Go();
        n = PORT_F(char*, n, 0x14);
    } while (n);
}
