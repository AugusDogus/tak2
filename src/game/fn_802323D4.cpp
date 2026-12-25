#include "port/types.h"
struct V3 { S32 x, y, z; };
// Sets the flag at +0x5c and stores the vector at +0x60.
extern "C" void LineToTerrain__SetHitPoint(char* o, V3* p)
{
    PORT_F(S32, o, 0x5c) = 1;
    PORT_F(V3, o, 0x60) = *p;
}
