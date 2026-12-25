#include "port/types.h"
extern "C" void Animation__SetFrameFraction(void* p, float);
// Refreshes entry i (0x14 bytes from +0x108) of the owner.
extern "C" void fn_8023BDC4(char* o, int i, float pf1)
{
    Animation__SetFrameFraction(PORT_F(char*, o, 0x80) + (i * 0x14 + 0x108), pf1);
}
