#include "port/types.h"
extern "C" void fn_802478CC(void* o, void* e);
// Releases the entries of the list at +0x3c that have no child (+0).
extern "C" void fn_802479DC(char* o)
{
    char* n = PORT_F(char*, o, 0x3c);
    while (n) {
        if (PORT_F(S32, n, 0)) {
            n = PORT_F(char*, n, 0x10);
        } else {
            char* c = n;
            n = PORT_F(char*, n, 0x10);
            fn_802478CC(o, c);
        }
    }
}
