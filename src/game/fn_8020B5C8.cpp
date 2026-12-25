#include "port/types.h"
extern "C" {
extern GP(char) gShadows;
int fn_802E83A8(void* g, int h);
int fn_802E83C8(void* g, int h);
}
// Switches the effect (+0x3f4) on or off.
extern "C" void fn_8020B5C8(char* o, int on)
{
    int h = PORT_F(S32, o, 0x3f4);
    if (h) {
        if (on) fn_802E83A8(gShadows, h);
        else fn_802E83C8(gShadows, h);
    }
}
