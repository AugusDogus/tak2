#include "port/types.h"
extern "C" void fn_802478CC(void* o, void* e);
// Releases every entry of the list at +0x3c.
extern "C" void fn_80247990(char* o)
{
    char* n = PORT_F(char*, o, 0x3c);
    if (n) do {
        char* c = n;
        n = PORT_F(char*, n, 0x10);
        fn_802478CC(o, c);
    } while (n);
}
