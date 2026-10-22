#include "port/types.h"
#include "game/vtab.h"
struct Ob { char d[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS4(f) virtual void Go(); };   // vptr at +0x30, slot 44
// Calls the virtual and recurses into both children (+0x24, +0x28) of the node at +0x184.
extern "C" void fn_80250B30(char* o)
{
    ((Ob*)o)->Go();
    if (PORT_F(S32, o, 0x184)) {
        char* a = PORT_F(char*, PORT_F(char*, o, 0x184), 0x24);
        if (a) fn_80250B30(a);
        char* b = PORT_F(char*, PORT_F(char*, o, 0x184), 0x28);
        if (b) fn_80250B30(b);
    }
}
