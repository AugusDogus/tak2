#include "port/types.h"
#include "game/vtab.h"
extern "C" void fn_80312B9C(void* h, int v);
// Clears the state and stops the handle (+0x1c0); returns 1.
extern "C" int fn_80263438(char* o)
{
    char* h = PORT_F(char*, o, 0x1c0);
    if (h) {
        int z = 0;
        PORT_F(S32, o, 0x1d0) = z;
        PORT_F(S32, o, 0x1cc) = z;
        fn_80312B9C(h, 0);
    }
    return 1;
}
