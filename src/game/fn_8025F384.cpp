#include "port/types.h"
#include "game/vtab.h"
struct Ob { char d[0x60]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) virtual void Go(); };   // vptr at +0x60, slot 40
// Marks the entry (+4) and notifies through the virtual; returns whether an entry was given.
extern "C" int SoundDriver__UnloadBank(char* o, char* p)
{
    int r;
    if (p) {
        PORT_F(S32, p, 4) = 1;
        ((Ob*)o)->Go();
        r = 1;
    } else {
        r = 0;
    }
    return r;
}
