#include "port/types.h"
#include "game/vtab.h"
extern "C" void Voice3D__ApplySpatialization(void* o);
// Stores the value at +0x98 and refreshes.
extern "C" void fn_802679F8(char* o, float f)
{
    PORT_F(F32, o, 0x98) = f;
    Voice3D__ApplySpatialization(o);
}
