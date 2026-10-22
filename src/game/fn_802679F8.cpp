#include "port/types.h"
#include "game/vtab.h"
extern "C" void fn_80268328(void* o);
// Stores the value at +0x98 and refreshes.
extern "C" void fn_802679F8(char* o, float f)
{
    PORT_F(F32, o, 0x98) = f;
    fn_80268328(o);
}
