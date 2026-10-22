#include "port/types.h"
#include "game/vtab.h"
extern "C" void fn_80312B9C(void* h, int v);
// Starts the handle (+0x1c0) when it has a pending item (+0x1c8) and records the state; returns 1.
extern "C" int fn_802633CC(char* o)
{
    char* h = PORT_F(char*, o, 0x1c0);
    if (h) {
        int r;
        if (PORT_F(S32, o, 0x1c8)) {
            PORT_F(S32, o, 0x1d0) = 1;
            fn_80312B9C(h, 1);
            r = 0;
        } else {
            r = 1;
        }
        PORT_F(S32, o, 0x1cc) = r;
    }
    return 1;
}
