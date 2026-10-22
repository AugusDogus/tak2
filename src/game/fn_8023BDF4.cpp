#include "port/types.h"
extern "C" void fn_802AFEC4(void* p, float);
// Refreshes the entry at +0x11c of the owner.
extern "C" void fn_8023BDF4(char* o, float pf1)
{
    fn_802AFEC4(PORT_F(char*, o, 0x80) + 0x11c, pf1);
}
