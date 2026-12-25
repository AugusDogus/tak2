#include "port/types.h"
extern "C" void Animation__SetFrameFraction(void* p, float);
// Refreshes the entry at +0x11c of the owner.
extern "C" void fn_8023BDF4(char* o, float pf1)
{
    Animation__SetFrameFraction(PORT_F(char*, o, 0x80) + 0x11c, pf1);
}
