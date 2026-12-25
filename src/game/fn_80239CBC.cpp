#include "port/types.h"
#include "game/vtab.h"
struct Nd { char d[0x34]; VS6(a) virtual void Go(); };   // slot 6
// Calls the virtual on every node of the sibling list.
extern "C" void BoneChainSet__ResetAll(char* o)
{
    char* n = PORT_F(char*, o, 0);
    if (n) do {
        ((Nd*)n)->Go();
        n = PORT_F(char*, n, 0x17c);
    } while (n);
}
