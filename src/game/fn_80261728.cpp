#include "port/types.h"
#include "game/vtab.h"
// Frees the buffer at +0x64; returns 1.
extern "C" int fn_80261728(char* o)
{
    char* b = PORT_F(char*, o, 0x64);
    if (b) {
        delete b;
        PORT_F(S32, o, 0x64) = 0;
    }
    return 1;
}
