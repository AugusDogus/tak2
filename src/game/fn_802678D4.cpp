#include "port/types.h"
#include "game/vtab.h"
struct V3 { S32 x, y, z; };
extern "C" void Voice3D__ApplySpatialization(void* o);
// Stores the vector at +0x64, clears +0x74 and refreshes.
extern "C" void Voice3D__SetFixedPosition(char* o, V3* p)
{
    PORT_F(V3, o, 0x64) = *p;
    PORT_F(S32, o, 0x74) = 0;
    Voice3D__ApplySpatialization(o);
}
