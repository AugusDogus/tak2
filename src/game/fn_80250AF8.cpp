#include "port/types.h"
#include "game/vtab.h"
extern "C" void fn_80250B30(void* o);
// Runs fn_80250B30 on the second child (+0x28) of the node at +0x184 when present.
extern "C" void fn_80250AF8(char* o)
{
    char* n = PORT_F(char*, o, 0x184);
    if (n) {
        char* m = PORT_F(char*, n, 0x28);
        if (m) fn_80250B30(m);
    }
}
