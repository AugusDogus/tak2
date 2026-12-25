#include "port/types.h"
extern "C" {
extern GP(char) gShadows;
int fn_802E8364(void* g, void* h);
}
// Releases the effect (+0x3f4).
extern "C" void fn_8020B644(char* o)
{
    if (PORT_F(S32, o, 0x3f4)) {
        if (gShadows) {
            fn_802E8364(gShadows, o + 0x3f4);
            PORT_F(S32, o, 0x3f4) = 0;
        }
    }
}
