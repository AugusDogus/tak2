#include "port/types.h"
extern "C" float CPath_GetLength(void* p);
// Scales the value of the object at +4 by the argument into +0x1c.
extern "C" void PathFollower__SetDistanceFromT(char* o, float f)
{
    char* p = PORT_F(char*, o, 4);
    if (p) PORT_F(F32, o, 0x1c) = f * CPath_GetLength(p);
}
